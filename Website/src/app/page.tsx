import { Suspense } from 'react';
import RunList from '@/components/RunList';

export default function Home() {
  return (
    <div className="space-y-6">
      <div className="bg-white shadow rounded-lg p-6">
        <h2 className="text-2xl font-bold text-gray-900 mb-4">Recent Runs</h2>
        <Suspense fallback={<div>Loading runs...</div>}>
          <RunList />
        </Suspense>
      </div>
    </div>
  );
} 