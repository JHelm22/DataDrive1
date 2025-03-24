import { Suspense } from 'react';
import RunDetails from '@/components/RunDetails';

export default function RunPage({ params }: { params: { runId: string } }) {
  return (
    <div className="space-y-6">
      <div className="bg-white shadow rounded-lg p-6">
        <h2 className="text-2xl font-bold text-gray-900 mb-4">Run Details</h2>
        <Suspense fallback={<div>Loading run details...</div>}>
          <RunDetails runId={params.runId} />
        </Suspense>
      </div>
    </div>
  );
} 